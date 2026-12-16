# Hull Cancellation

The nightly batch picks up open hull cancellation records and carries them into the bordereau extract.
Underwriting authority limits apply to the hull cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| hull ref | str | 10 |
| contact email | str | 80 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| tax amount | dec | 13 |
| created by | str | 12 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Finance team.
