# Apac1Marine Cancellation

The nightly batch picks up open apac1marine cancellation records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1marine cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| marine ref | str | 16 |
| container count | int | 5 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| port of loading | str | 5 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| created by | str | 12 |

Owner: Reinsurance team.
