# Gulf1Offshore Depot

The nightly batch picks up open gulf1offshore depot records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1offshore depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| offshore ref | str | 16 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| country code | code | 2 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
