# Emea2Liability Claim

Every change to a emea2liability claim is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea2liability claim; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| liability ref | str | 12 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| container count | int | 5 |
| peril code | code | 4 |

Owner: Claims team.
