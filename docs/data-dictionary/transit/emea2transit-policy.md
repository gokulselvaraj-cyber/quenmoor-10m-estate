# Emea2Transit Policy

The nightly batch picks up open emea2transit policy records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2transit policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| transit ref | str | 12 |
| expiry date | date | 8 |
| container count | int | 5 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| created by | str | 12 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| rate pct | dec | 7 |
| cargo class | code | 4 |

Owner: Finance team.
