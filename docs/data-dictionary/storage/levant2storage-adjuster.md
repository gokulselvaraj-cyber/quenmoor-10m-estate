# Levant2Storage Adjuster

The nightly batch picks up open levant2storage adjuster records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2storage adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| storage ref | str | 12 |
| rate pct | dec | 7 |
| status code | code | 3 |
| created ts | ts | 26 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| contact email | str | 80 |

Owner: Reinsurance team.
