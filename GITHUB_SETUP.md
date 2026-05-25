# GitHub Setup Instructions

Your local git repository is ready! Follow these steps to push to GitHub:

## Step 1: Create GitHub Repository

1. Go to https://github.com/new
2. Repository name: `hdd-disk-scheduler` (or any name you prefer)
3. Description: "Disk scheduling system with FCFS, SSTF, and SCAN algorithms for UNIX"
4. Choose **Public** or **Private**
5. **DO NOT** initialize with README, .gitignore, or license (we already have these)
6. Click **Create repository**

## Step 2: Push to GitHub

After creating the repository, GitHub will show you commands. Use these:

```bash
cd C:\Users\dhruv\Desktop\UNIX
git remote add origin https://github.com/YOUR_USERNAME/hdd-disk-scheduler.git
git branch -M main
git push -u origin main
```

**Replace `YOUR_USERNAME` with your actual GitHub username!**

## Alternative: Using SSH (if you have SSH keys set up)

```bash
git remote add origin git@github.com:YOUR_USERNAME/hdd-disk-scheduler.git
git branch -M main
git push -u origin main
```

## If You Need to Authenticate

- GitHub may ask for your username and password
- For HTTPS, you might need a Personal Access Token instead of password
- Generate token at: https://github.com/settings/tokens
- Select scope: `repo` (full control of private repositories)

## Verify

After pushing, visit your repository URL:
`https://github.com/YOUR_USERNAME/hdd-disk-scheduler`

You should see all your files there!


