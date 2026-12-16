# Apac Cargo Limit

The apac cargo limit is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac cargo limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| cargo ref | str | 10 |
| priority | int | 3 |
| insured name | str | 60 |
| line count | int | 5 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| cargo class | code | 4 |

Owner: Underwriting team.
