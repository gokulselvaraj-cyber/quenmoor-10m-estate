# Baltic Broker Exclusion

The nightly batch picks up open baltic broker exclusion records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic broker exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| broker ref | str | 12 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| priority | int | 3 |
| gross amount | dec | 15 |
| line count | int | 5 |
| lien flag | bool | 1 |
| port of loading | str | 5 |

Owner: Reinsurance team.
