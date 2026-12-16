# Baltic Transit Treaty

The baltic transit treaty is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic transit treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| transit ref | str | 16 |
| net amount | dec | 15 |
| priority | int | 3 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| country code | code | 2 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| contact email | str | 80 |
| currency code | code | 3 |
| broker ref | str | 14 |

Owner: Operations team.
