# Emea2Fleet Slip

Underwriting authority limits apply to the emea2fleet slip; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the emea2fleet slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| fleet ref | str | 16 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| container count | int | 5 |
| quantity | int | 9 |
| cargo class | code | 4 |
| remarks | str | 120 |

Owner: Reinsurance team.
