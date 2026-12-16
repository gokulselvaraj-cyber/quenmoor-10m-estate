# Apac1Project Peril

The apac1project peril is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1project peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| project ref | str | 12 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
