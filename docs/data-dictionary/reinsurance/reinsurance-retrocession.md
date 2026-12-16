# Reinsurance Retrocession

Every change to a reinsurance retrocession is written to the audit table with the user id and a timestamp.
Finance reconciles the reinsurance retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| reinsurance ref | str | 16 |
| insured name | str | 60 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| country code | code | 2 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |

Owner: Claims team.
