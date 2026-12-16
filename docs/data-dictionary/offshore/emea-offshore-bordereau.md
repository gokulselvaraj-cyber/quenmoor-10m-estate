# Emea Offshore Bordereau

The nightly batch picks up open emea offshore bordereau records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea offshore bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| offshore ref | str | 12 |
| expiry date | date | 8 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| created by | str | 12 |
| settlement date | date | 8 |

Owner: Operations team.
