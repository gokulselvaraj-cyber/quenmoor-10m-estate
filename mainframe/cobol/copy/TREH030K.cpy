      * ==================================================================
      * COPYBOOK : TREH030K - IBERIA HULL TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREH030K.
           05  TREH-REC-TYPE        PIC X(2).
           05  TREH-TREATY-NO             PIC X(12).
           05  TREH-HULL-REF              PIC X(12).
           05  TREH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREH-APPROVED-FLAG         PIC X.
           05  TREH-VESSEL-NAME           PIC X(40).
           05  TREH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREH-LIEN-FLAG             PIC X.
           05  TREH-VOYAGE-REF            PIC X(16).
           05  TREH-LINE-COUNT            PIC S9(9) COMP.
           05  TREH-CONTACT-EMAIL         PIC X(80).
           05  TREH-CREATED-BY            PIC X(12).
           05  TREH-FILLER          PIC X(36).
