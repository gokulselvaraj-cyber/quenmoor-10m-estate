# Gulf1Offshore Limit

Underwriting authority limits apply to the gulf1offshore limit; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1offshore limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| offshore ref | str | 12 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| settlement date | date | 8 |

Owner: Finance team.
