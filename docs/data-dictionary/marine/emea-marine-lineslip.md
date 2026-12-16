# Emea Marine Lineslip

The nightly batch picks up open emea marine lineslip records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea marine lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| marine ref | str | 12 |
| broker ref | str | 14 |
| created by | str | 12 |
| country code | code | 2 |
| container count | int | 5 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| quantity | int | 9 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| lien flag | bool | 1 |

Owner: Finance team.
