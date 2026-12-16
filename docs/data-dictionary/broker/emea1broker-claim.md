# Emea1Broker Claim

Underwriting authority limits apply to the emea1broker claim; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1broker claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| broker ref | str | 10 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| remarks | str | 120 |
| effective date | date | 8 |

Owner: Operations team.
