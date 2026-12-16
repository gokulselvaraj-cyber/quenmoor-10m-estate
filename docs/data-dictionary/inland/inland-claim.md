# Inland Claim

The inland claim is created when the broker binds cover and is closed once the final settlement is posted.
The inland claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| inland ref | str | 12 |
| effective date | date | 8 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| line count | int | 5 |
| settlement date | date | 8 |
| peril code | code | 4 |
| net amount | dec | 15 |
| remarks | str | 120 |

Owner: Claims team.
