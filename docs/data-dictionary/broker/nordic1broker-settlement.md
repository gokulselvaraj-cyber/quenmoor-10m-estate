# Nordic1Broker Settlement

Underwriting authority limits apply to the nordic1broker settlement; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1broker settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| broker ref | str | 10 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| country code | code | 2 |
| created by | str | 12 |
| settlement date | date | 8 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
