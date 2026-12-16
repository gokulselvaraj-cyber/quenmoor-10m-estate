# Amer1Inland Exposure

The nightly batch picks up open amer1inland exposure records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1inland exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| inland ref | str | 10 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| priority | int | 3 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
