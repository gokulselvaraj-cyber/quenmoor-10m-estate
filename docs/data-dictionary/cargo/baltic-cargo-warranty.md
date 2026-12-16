# Baltic Cargo Warranty

The nightly batch picks up open baltic cargo warranty records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic cargo warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| cargo ref | str | 16 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| status code | code | 3 |
| voyage ref | str | 16 |
| country code | code | 2 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |

Owner: Finance team.
