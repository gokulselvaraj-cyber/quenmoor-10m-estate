# Nordic Cargo Rate

The nightly batch picks up open nordic cargo rate records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic cargo rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| cargo ref | str | 12 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| vessel name | str | 40 |

Owner: Reinsurance team.
