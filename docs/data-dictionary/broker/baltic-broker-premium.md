# Baltic Broker Premium

Every change to a baltic broker premium is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic broker premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| broker ref | str | 12 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| priority | int | 3 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
