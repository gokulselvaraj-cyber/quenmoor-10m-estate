      * ==================================================================
      * COPYBOOK : CERM00PN - EMEA MARINE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERM00PN.
           05  CERM-REC-TYPE        PIC X(2).
           05  CERM-CERTIFICATE-NO        PIC X(12).
           05  CERM-MARINE-REF            PIC X(16).
           05  CERM-CARGO-CLASS           PIC X(4).
           05  CERM-VESSEL-NAME           PIC X(40).
           05  CERM-LINE-COUNT            PIC S9(9) COMP.
           05  CERM-STATUS-CODE           PIC X(3).
           05  CERM-TREATY-REF            PIC X(12).
           05  CERM-APPROVED-FLAG         PIC X.
           05  CERM-UPDATED-TS            PIC X(26).
           05  CERM-CURRENCY-CODE         PIC X(3).
           05  CERM-FILLER          PIC X(27).
