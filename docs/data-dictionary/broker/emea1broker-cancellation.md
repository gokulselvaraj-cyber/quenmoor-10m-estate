# Emea1Broker Cancellation

Underwriting authority limits apply to the emea1broker cancellation; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1broker cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| broker ref | str | 10 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| status code | code | 3 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
