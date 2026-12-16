# Emea Offshore Tariff

Underwriting authority limits apply to the emea offshore tariff; amounts above the limit go to a referral queue.
The nightly batch picks up open emea offshore tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| offshore ref | str | 16 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| created by | str | 12 |
| voyage ref | str | 16 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| port of discharge | str | 5 |

Owner: Claims team.
