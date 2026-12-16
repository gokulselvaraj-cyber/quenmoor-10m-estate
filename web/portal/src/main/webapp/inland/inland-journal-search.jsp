<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-journal-search: inland journal for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Journal" />
</jsp:include>
<div class="qnm-page qnm-inland-journal">
  <h1>Inland Journal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Journal no</th>
      <th>Inland ref</th>
      <th>Effective date</th>
      <th>Surveyor ref</th>
      <th>Cargo class</th>
      <th>Net amount</th>
      <th>Expiry date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandJournalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.journalNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${inlandJournal.inlandRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandJournal.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandJournal.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-journal.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandJournal.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-journal.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandJournal.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-journal.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${inlandJournal.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-journal.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(inlandJournal.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${inlandJournal.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-journal.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandJournal.approvedFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandJournal.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandJournal.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-journal.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandJournal.journalNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-journal.journal-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandJournal.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-journal.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandJournal.inlandRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandJournal.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandJournal.createdBy == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandJournal.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandJournal.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-journal.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(inlandJournal.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(inlandJournal.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${inlandJournal.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-journal.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${inlandJournal.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-journal.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(inlandJournal.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${inlandJournal.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-journal.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${inlandJournal.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-journal.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(inlandJournal.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${inlandJournal.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-journal.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandJournal.surveyorRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandJournal.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(inlandJournal.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
