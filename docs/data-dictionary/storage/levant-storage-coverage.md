# Levant Storage Coverage

The nightly batch picks up open levant storage coverage records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant storage coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| storage ref | str | 16 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| effective date | date | 8 |
| priority | int | 3 |

Owner: Claims team.
