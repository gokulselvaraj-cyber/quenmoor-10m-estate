# Nordic Transit Port

Underwriting authority limits apply to the nordic transit port; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic transit port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| transit ref | str | 12 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| country code | code | 2 |
| remarks | str | 120 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| cargo class | code | 4 |

Owner: Finance team.
