# Gulf1Project Salvage

Every change to a gulf1project salvage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1project salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| project ref | str | 10 |
| country code | code | 2 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| line count | int | 5 |
| effective date | date | 8 |

Owner: Reinsurance team.
