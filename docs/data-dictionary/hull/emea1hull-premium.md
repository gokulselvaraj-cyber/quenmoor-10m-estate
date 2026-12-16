# Emea1Hull Premium

The nightly batch picks up open emea1hull premium records and carries them into the bordereau extract.
Finance reconciles the emea1hull premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| hull ref | str | 12 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| insured name | str | 60 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| remarks | str | 120 |
| status code | code | 3 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
