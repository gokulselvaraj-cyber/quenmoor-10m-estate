# Emea Offshore Carrier

Underwriting authority limits apply to the emea offshore carrier; amounts above the limit go to a referral queue.
The nightly batch picks up open emea offshore carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| offshore ref | str | 16 |
| voyage ref | str | 16 |
| line count | int | 5 |
| created by | str | 12 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| remarks | str | 120 |
| lien flag | bool | 1 |

Owner: Claims team.
