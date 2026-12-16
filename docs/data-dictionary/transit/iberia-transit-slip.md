# Iberia Transit Slip

The iberia transit slip is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia transit slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| transit ref | str | 16 |
| contact email | str | 80 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| line count | int | 5 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| net amount | dec | 15 |

Owner: Finance team.
