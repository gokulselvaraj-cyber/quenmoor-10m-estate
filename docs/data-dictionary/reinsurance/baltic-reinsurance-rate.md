# Baltic Reinsurance Rate

The nightly batch picks up open baltic reinsurance rate records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic reinsurance rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| reinsurance ref | str | 10 |
| container count | int | 5 |
| priority | int | 3 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| effective date | date | 8 |

Owner: Operations team.
