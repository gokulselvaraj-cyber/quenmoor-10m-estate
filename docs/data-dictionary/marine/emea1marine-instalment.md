# Emea1Marine Instalment

Underwriting authority limits apply to the emea1marine instalment; amounts above the limit go to a referral queue.
Every change to a emea1marine instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| marine ref | str | 16 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |

Owner: Claims team.
