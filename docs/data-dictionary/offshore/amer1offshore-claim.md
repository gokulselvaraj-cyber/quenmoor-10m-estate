# Amer1Offshore Claim

The nightly batch picks up open amer1offshore claim records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1offshore claim; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| offshore ref | str | 10 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| vessel name | str | 40 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| peril code | code | 4 |

Owner: Reinsurance team.
