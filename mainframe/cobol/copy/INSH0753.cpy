      * ==================================================================
      * COPYBOOK : INSH0753 - NORDIC1HULL INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH0753.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSURED-NO            PIC X(12).
           05  INSH-HULL-REF              PIC X(10).
           05  INSH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSH-QUANTITY              PIC S9(9) COMP.
           05  INSH-PORT-OF-DISCHARGE     PIC X(5).
           05  INSH-STATUS-CODE           PIC X(3).
           05  INSH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSH-VESSEL-NAME           PIC X(40).
           05  INSH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSH-SURVEYOR-REF          PIC X(12).
           05  INSH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSH-APPROVED-FLAG         PIC X.
           05  INSH-FILLER          PIC X(31).
