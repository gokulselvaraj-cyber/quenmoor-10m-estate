# Transit Excess

Every change to a transit excess is written to the audit table with the user id and a timestamp.
Every change to a transit excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| transit ref | str | 16 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| updated ts | ts | 26 |

Owner: Operations team.
