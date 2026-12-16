      * ==================================================================
      * COPYBOOK : RECO001N - OFFSHORE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECO001N.
           05  RECO-REC-TYPE        PIC X(2).
           05  RECO-RECONCILIATION-NO     PIC X(12).
           05  RECO-OFFSHORE-REF          PIC X(12).
           05  RECO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECO-PERIL-CODE            PIC X(4).
           05  RECO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECO-SURVEYOR-REF          PIC X(12).
           05  RECO-VESSEL-NAME           PIC X(40).
           05  RECO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECO-STATUS-CODE           PIC X(3).
           05  RECO-LIEN-FLAG             PIC X.
           05  RECO-CONTACT-EMAIL         PIC X(80).
           05  RECO-TREATY-REF            PIC X(12).
           05  RECO-COUNTRY-CODE          PIC X(2).
           05  RECO-QUANTITY              PIC S9(9) COMP.
           05  RECO-FILLER          PIC X(27).
