# Emea1Liability Vessel

Every change to a emea1liability vessel is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1liability vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| liability ref | str | 12 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| created by | str | 12 |
| country code | code | 2 |
| line count | int | 5 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| expiry date | date | 8 |
| updated ts | ts | 26 |

Owner: Underwriting team.
