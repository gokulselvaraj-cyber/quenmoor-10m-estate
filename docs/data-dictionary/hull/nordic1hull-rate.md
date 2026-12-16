# Nordic1Hull Rate

The nightly batch picks up open nordic1hull rate records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1hull rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| hull ref | str | 10 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| created by | str | 12 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
