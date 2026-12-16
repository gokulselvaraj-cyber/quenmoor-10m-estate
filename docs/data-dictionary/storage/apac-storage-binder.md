# Apac Storage Binder

The nightly batch picks up open apac storage binder records and carries them into the bordereau extract.
Every change to a apac storage binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| storage ref | str | 10 |
| expiry date | date | 8 |
| status code | code | 3 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| created by | str | 12 |
| effective date | date | 8 |
| line count | int | 5 |

Owner: Claims team.
