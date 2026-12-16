# Emea Storage Recovery

Underwriting authority limits apply to the emea storage recovery; amounts above the limit go to a referral queue.
Every change to a emea storage recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| storage ref | str | 16 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| created ts | ts | 26 |

Owner: Claims team.
