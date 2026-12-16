# Emea Marine Binder

Underwriting authority limits apply to the emea marine binder; amounts above the limit go to a referral queue.
Every change to a emea marine binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| marine ref | str | 12 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| vessel name | str | 40 |
| priority | int | 3 |
| settlement date | date | 8 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| created ts | ts | 26 |

Owner: Reinsurance team.
