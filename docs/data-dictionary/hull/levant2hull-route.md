# Levant2Hull Route

The nightly batch picks up open levant2hull route records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2hull route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| hull ref | str | 16 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| peril code | code | 4 |
| container count | int | 5 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |

Owner: Operations team.
