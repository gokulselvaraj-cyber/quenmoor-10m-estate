# Amer1Cargo Recovery

Underwriting authority limits apply to the amer1cargo recovery; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1cargo recovery records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| cargo ref | str | 16 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| settlement date | date | 8 |

Owner: Finance team.
