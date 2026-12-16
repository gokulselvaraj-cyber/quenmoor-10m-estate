# Gulf Project Port

The nightly batch picks up open gulf project port records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf project port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| project ref | str | 16 |
| port of loading | str | 5 |
| country code | code | 2 |
| created by | str | 12 |
| vessel name | str | 40 |
| status code | code | 3 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| priority | int | 3 |

Owner: Operations team.
