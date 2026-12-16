# Emea Fleet Vessel

The nightly batch picks up open emea fleet vessel records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea fleet vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| fleet ref | str | 10 |
| insured name | str | 60 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| priority | int | 3 |

Owner: Operations team.
