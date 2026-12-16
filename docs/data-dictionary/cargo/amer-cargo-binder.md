# Amer Cargo Binder

Underwriting authority limits apply to the amer cargo binder; amounts above the limit go to a referral queue.
Every change to a amer cargo binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| cargo ref | str | 16 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| currency code | code | 3 |

Owner: Underwriting team.
