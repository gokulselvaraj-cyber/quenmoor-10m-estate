# Emea1Inland Endorsement

Underwriting authority limits apply to the emea1inland endorsement; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1inland endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| inland ref | str | 16 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| quantity | int | 9 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| contact email | str | 80 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |

Owner: Underwriting team.
