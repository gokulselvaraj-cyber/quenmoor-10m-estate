# Emea2Marine Carrier

The nightly batch picks up open emea2marine carrier records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2marine carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| marine ref | str | 12 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| country code | code | 2 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| settlement date | date | 8 |

Owner: Finance team.
