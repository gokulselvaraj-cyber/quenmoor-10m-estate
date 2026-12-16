# Iberia Offshore Certificate

The nightly batch picks up open iberia offshore certificate records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia offshore certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| offshore ref | str | 10 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| effective date | date | 8 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| cargo class | code | 4 |

Owner: Underwriting team.
