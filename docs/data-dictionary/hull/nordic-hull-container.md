# Nordic Hull Container

The nightly batch picks up open nordic hull container records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic hull container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| hull ref | str | 10 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| port of loading | str | 5 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| quantity | int | 9 |

Owner: Underwriting team.
