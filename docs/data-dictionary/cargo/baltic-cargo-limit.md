# Baltic Cargo Limit

The nightly batch picks up open baltic cargo limit records and carries them into the bordereau extract.
Every change to a baltic cargo limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| cargo ref | str | 12 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| line count | int | 5 |
| created by | str | 12 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| insured name | str | 60 |
| country code | code | 2 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
