# Gulf Marine Allocation

The nightly batch picks up open gulf marine allocation records and carries them into the bordereau extract.
The nightly batch picks up open gulf marine allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| marine ref | str | 16 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| remarks | str | 120 |
| contact email | str | 80 |
| created ts | ts | 26 |
| status code | code | 3 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |

Owner: Claims team.
