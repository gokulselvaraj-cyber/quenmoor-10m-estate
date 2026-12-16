# Apac1Cargo Binder

The nightly batch picks up open apac1cargo binder records and carries them into the bordereau extract.
Every change to a apac1cargo binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| cargo ref | str | 10 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| settlement date | date | 8 |
| quantity | int | 9 |
| expiry date | date | 8 |
| priority | int | 3 |
| port of discharge | str | 5 |
| created by | str | 12 |
| country code | code | 2 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |

Owner: Claims team.
