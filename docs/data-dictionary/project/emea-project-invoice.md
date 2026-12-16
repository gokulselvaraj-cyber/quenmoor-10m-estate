# Emea Project Invoice

The emea project invoice is created when the broker binds cover and is closed once the final settlement is posted.
The emea project invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| project ref | str | 12 |
| effective date | date | 8 |
| contact email | str | 80 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| status code | code | 3 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| priority | int | 3 |

Owner: Underwriting team.
