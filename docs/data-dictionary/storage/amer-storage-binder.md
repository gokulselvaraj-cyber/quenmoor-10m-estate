# Amer Storage Binder

Every change to a amer storage binder is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer storage binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| storage ref | str | 12 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| priority | int | 3 |
| contact email | str | 80 |
| status code | code | 3 |

Owner: Claims team.
