# Emea1Transit Voyage

The emea1transit voyage is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1transit voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| transit ref | str | 10 |
| remarks | str | 120 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| priority | int | 3 |

Owner: Claims team.
