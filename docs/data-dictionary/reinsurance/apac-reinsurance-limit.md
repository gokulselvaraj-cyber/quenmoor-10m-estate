# Apac Reinsurance Limit

Every change to a apac reinsurance limit is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac reinsurance limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| reinsurance ref | str | 10 |
| line count | int | 5 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| treaty ref | str | 12 |

Owner: Underwriting team.
