# Nordic Hull Warranty

The nightly batch picks up open nordic hull warranty records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic hull warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| hull ref | str | 10 |
| broker ref | str | 14 |
| effective date | date | 8 |
| container count | int | 5 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |

Owner: Underwriting team.
