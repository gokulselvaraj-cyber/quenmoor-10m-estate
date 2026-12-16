# Amer Storage Peril

Underwriting authority limits apply to the amer storage peril; amounts above the limit go to a referral queue.
The nightly batch picks up open amer storage peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| storage ref | str | 12 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| country code | code | 2 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| created by | str | 12 |
| gross weight kg | dec | 11 |

Owner: Finance team.
