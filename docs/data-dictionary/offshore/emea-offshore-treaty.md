# Emea Offshore Treaty

Underwriting authority limits apply to the emea offshore treaty; amounts above the limit go to a referral queue.
The nightly batch picks up open emea offshore treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| offshore ref | str | 12 |
| priority | int | 3 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| country code | code | 2 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| vessel name | str | 40 |

Owner: Reinsurance team.
