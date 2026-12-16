# Iberia1Transit Retrocession

Finance reconciles the iberia1transit retrocession totals against the ledger at the end of each period.
Every change to a iberia1transit retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| transit ref | str | 10 |
| country code | code | 2 |
| lien flag | bool | 1 |
| line count | int | 5 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| net amount | dec | 15 |

Owner: Underwriting team.
