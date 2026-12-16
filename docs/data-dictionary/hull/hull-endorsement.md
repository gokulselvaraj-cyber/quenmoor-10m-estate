# Hull Endorsement

The hull endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a hull endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| hull ref | str | 12 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| status code | code | 3 |
| broker ref | str | 14 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Operations team.
