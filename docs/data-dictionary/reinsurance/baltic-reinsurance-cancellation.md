# Baltic Reinsurance Cancellation

Underwriting authority limits apply to the baltic reinsurance cancellation; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic reinsurance cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| reinsurance ref | str | 12 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
