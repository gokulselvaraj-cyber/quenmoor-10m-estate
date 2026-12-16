# Levant Fleet Slip

Finance reconciles the levant fleet slip totals against the ledger at the end of each period.
The nightly batch picks up open levant fleet slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| fleet ref | str | 16 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| created by | str | 12 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| quantity | int | 9 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| country code | code | 2 |

Owner: Claims team.
