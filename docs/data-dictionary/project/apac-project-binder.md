# Apac Project Binder

Underwriting authority limits apply to the apac project binder; amounts above the limit go to a referral queue.
Every change to a apac project binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| project ref | str | 12 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| container count | int | 5 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| status code | code | 3 |
| port of discharge | str | 5 |

Owner: Claims team.
