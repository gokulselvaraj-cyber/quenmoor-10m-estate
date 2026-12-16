# Marine Binder

The marine binder is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a marine binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| marine ref | str | 10 |
| country code | code | 2 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| insured name | str | 60 |
| remarks | str | 120 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| effective date | date | 8 |

Owner: Claims team.
