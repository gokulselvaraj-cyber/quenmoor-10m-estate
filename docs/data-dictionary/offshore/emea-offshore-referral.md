# Emea Offshore Referral

The nightly batch picks up open emea offshore referral records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea offshore referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| offshore ref | str | 12 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| country code | code | 2 |
| created by | str | 12 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| effective date | date | 8 |

Owner: Operations team.
