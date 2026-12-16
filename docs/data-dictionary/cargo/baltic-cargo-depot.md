# Baltic Cargo Depot

The nightly batch picks up open baltic cargo depot records and carries them into the bordereau extract.
Every change to a baltic cargo depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| cargo ref | str | 10 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| priority | int | 3 |
| insured name | str | 60 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |

Owner: Underwriting team.
