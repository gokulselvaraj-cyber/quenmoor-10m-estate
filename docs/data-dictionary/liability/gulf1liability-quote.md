# Gulf1Liability Quote

The nightly batch picks up open gulf1liability quote records and carries them into the bordereau extract.
Every change to a gulf1liability quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| liability ref | str | 12 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| country code | code | 2 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| tax amount | dec | 13 |
| net amount | dec | 15 |

Owner: Operations team.
