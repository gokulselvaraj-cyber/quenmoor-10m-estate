      * ==================================================================
      * COPYBOOK : SURL04JS - LEVANT LIABILITY SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURL04JS.
           05  SURL-REC-TYPE        PIC X(2).
           05  SURL-SURVEYOR-NO           PIC X(12).
           05  SURL-LIABILITY-REF         PIC X(12).
           05  SURL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURL-INSURED-NAME          PIC X(60).
           05  SURL-TREATY-REF            PIC X(12).
           05  SURL-STATUS-CODE           PIC X(3).
           05  SURL-PRIORITY              PIC S9(9) COMP.
           05  SURL-CONTACT-EMAIL         PIC X(80).
           05  SURL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURL-VESSEL-NAME           PIC X(40).
           05  SURL-CREATED-TS            PIC X(26).
           05  SURL-FILLER          PIC X(32).
