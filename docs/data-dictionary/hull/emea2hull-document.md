# Emea2Hull Document

The nightly batch picks up open emea2hull document records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2hull document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| hull ref | str | 10 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| created by | str | 12 |
| expiry date | date | 8 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |

Owner: Finance team.
