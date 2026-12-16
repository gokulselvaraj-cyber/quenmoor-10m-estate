# Emea2Inland Settlement

Every change to a emea2inland settlement is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2inland settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| inland ref | str | 16 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| effective date | date | 8 |
| priority | int | 3 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
