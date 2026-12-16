# Apac Transit Binder

The nightly batch picks up open apac transit binder records and carries them into the bordereau extract.
Every change to a apac transit binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| transit ref | str | 10 |
| port of discharge | str | 5 |
| status code | code | 3 |
| container count | int | 5 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |

Owner: Reinsurance team.
