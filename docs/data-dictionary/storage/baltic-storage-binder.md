# Baltic Storage Binder

Every change to a baltic storage binder is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic storage binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| storage ref | str | 10 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| status code | code | 3 |
| created ts | ts | 26 |
| gross amount | dec | 15 |

Owner: Claims team.
