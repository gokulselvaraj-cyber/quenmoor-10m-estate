# Amer1Offshore Settlement

Underwriting authority limits apply to the amer1offshore settlement; amounts above the limit go to a referral queue.
Every change to a amer1offshore settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| offshore ref | str | 16 |
| remarks | str | 120 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| line count | int | 5 |
| lien flag | bool | 1 |
| country code | code | 2 |
| container count | int | 5 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
