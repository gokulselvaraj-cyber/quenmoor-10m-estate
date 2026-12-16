# Levant2Liability Slip

The nightly batch picks up open levant2liability slip records and carries them into the bordereau extract.
Finance reconciles the levant2liability slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| liability ref | str | 16 |
| container count | int | 5 |
| port of loading | str | 5 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |

Owner: Finance team.
