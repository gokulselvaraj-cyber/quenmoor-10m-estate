# Liability Adjuster

Underwriting authority limits apply to the liability adjuster; amounts above the limit go to a referral queue.
Every change to a liability adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| liability ref | str | 10 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| line count | int | 5 |
| created by | str | 12 |
| peril code | code | 4 |
| remarks | str | 120 |
| quantity | int | 9 |

Owner: Reinsurance team.
