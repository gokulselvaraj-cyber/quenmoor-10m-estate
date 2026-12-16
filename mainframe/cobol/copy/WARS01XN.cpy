      * ==================================================================
      * COPYBOOK : WARS01XN - AMER STORAGE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARS01XN.
           05  WARS-REC-TYPE        PIC X(2).
           05  WARS-WARRANTY-NO           PIC X(12).
           05  WARS-STORAGE-REF           PIC X(12).
           05  WARS-CONTACT-EMAIL         PIC X(80).
           05  WARS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARS-VOYAGE-REF            PIC X(16).
           05  WARS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARS-SURVEYOR-REF          PIC X(12).
           05  WARS-BROKER-REF            PIC X(14).
           05  WARS-FILLER          PIC X(27).
