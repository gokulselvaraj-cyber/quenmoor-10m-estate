# Emea1Transit Manifest

Every change to a emea1transit manifest is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1transit manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| transit ref | str | 16 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| priority | int | 3 |

Owner: Claims team.
