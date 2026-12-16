      * ==================================================================
      * COPYBOOK : INVS03XR - BALTIC STORAGE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVS03XR.
           05  INVS-REC-TYPE        PIC X(2).
           05  INVS-INVOICE-NO            PIC X(12).
           05  INVS-STORAGE-REF           PIC X(12).
           05  INVS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVS-CONTACT-EMAIL         PIC X(80).
           05  INVS-SURVEYOR-REF          PIC X(12).
           05  INVS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVS-BROKER-REF            PIC X(14).
           05  INVS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVS-VOYAGE-REF            PIC X(16).
           05  INVS-LIEN-FLAG             PIC X.
           05  INVS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVS-CANCELLED-FLAG        PIC X.
           05  INVS-TREATY-REF            PIC X(12).
           05  INVS-FILLER          PIC X(31).
