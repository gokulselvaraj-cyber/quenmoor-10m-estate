      * ==================================================================
      * COPYBOOK : JOUF01I2 - APAC FLEET JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUF01I2.
           05  JOUF-REC-TYPE        PIC X(2).
           05  JOUF-JOURNAL-NO            PIC X(12).
           05  JOUF-FLEET-REF             PIC X(16).
           05  JOUF-VOYAGE-REF            PIC X(16).
           05  JOUF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUF-APPROVED-FLAG         PIC X.
           05  JOUF-VESSEL-NAME           PIC X(40).
           05  JOUF-BROKER-REF            PIC X(14).
           05  JOUF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUF-LINE-COUNT            PIC S9(9) COMP.
           05  JOUF-FILLER          PIC X(18).
