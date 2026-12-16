# Amer Hull Cession

Finance reconciles the amer hull cession totals against the ledger at the end of each period.
The amer hull cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| hull ref | str | 12 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |

Owner: Underwriting team.
