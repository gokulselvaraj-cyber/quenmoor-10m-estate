      * ==================================================================
      * COPYBOOK : HOLH00OB - EMEA HULL HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLH00OB.
           05  HOLH-REC-TYPE        PIC X(2).
           05  HOLH-HOLD-NO               PIC X(12).
           05  HOLH-HULL-REF              PIC X(12).
           05  HOLH-REMARKS               PIC X(120).
           05  HOLH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLH-QUANTITY              PIC S9(9) COMP.
           05  HOLH-STATUS-CODE           PIC X(3).
           05  HOLH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLH-TREATY-REF            PIC X(12).
           05  HOLH-CREATED-BY            PIC X(12).
           05  HOLH-SURVEYOR-REF          PIC X(12).
           05  HOLH-FILLER          PIC X(27).
