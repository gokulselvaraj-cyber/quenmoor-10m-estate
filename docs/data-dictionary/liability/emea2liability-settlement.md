# Emea2Liability Settlement

The nightly batch picks up open emea2liability settlement records and carries them into the bordereau extract.
The nightly batch picks up open emea2liability settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| liability ref | str | 16 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
