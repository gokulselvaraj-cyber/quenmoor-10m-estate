# Baltic Cargo Insured

Every change to a baltic cargo insured is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic cargo insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| cargo ref | str | 16 |
| currency code | code | 3 |
| peril code | code | 4 |
| settlement date | date | 8 |
| status code | code | 3 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Operations team.
