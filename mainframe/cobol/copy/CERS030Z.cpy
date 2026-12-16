      * ==================================================================
      * COPYBOOK : CERS030Z - IBERIA STORAGE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERS030Z.
           05  CERS-REC-TYPE        PIC X(2).
           05  CERS-CERTIFICATE-NO        PIC X(12).
           05  CERS-STORAGE-REF           PIC X(16).
           05  CERS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERS-LINE-COUNT            PIC S9(9) COMP.
           05  CERS-PORT-OF-LOADING       PIC X(5).
           05  CERS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERS-TREATY-REF            PIC X(12).
           05  CERS-CONTACT-EMAIL         PIC X(80).
           05  CERS-LIEN-FLAG             PIC X.
           05  CERS-CURRENCY-CODE         PIC X(3).
           05  CERS-VOYAGE-REF            PIC X(16).
           05  CERS-SURVEYOR-REF          PIC X(12).
           05  CERS-STATUS-CODE           PIC X(3).
           05  CERS-REMARKS               PIC X(120).
           05  CERS-FILLER          PIC X(27).
