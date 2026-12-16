# Amer Broker Lineslip

Underwriting authority limits apply to the amer broker lineslip; amounts above the limit go to a referral queue.
The nightly batch picks up open amer broker lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| broker ref | str | 16 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| container count | int | 5 |
| effective date | date | 8 |

Owner: Finance team.
