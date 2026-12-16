<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-journal-summary: liability journal when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Journal" />
</jsp:include>
<div class="qnm-page qnm-liability-journal">
  <h1>Liability Journal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Journal no</th>
      <th>Liability ref</th>
      <th>Expiry date</th>
      <th>Vessel name</th>
      <th>Net amount</th>
      <th>Contact email</th>
      <th>Cancelled flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityJournalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.journalNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(liabilityJournal.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${liabilityJournal.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-journal.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityJournal.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-journal.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityJournal.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-journal.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityJournal.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-journal.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityJournal.netAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityJournal.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityJournal.cancelledFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityJournal.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="journalNo">Journal no</label>
    <input type="text" id="journalNo" name="journalNo" value="${fn:escapeXml(liabilityJournal.journalNo)}" />
    <span class="hint"><fmt:message key="hint.journal-no" /></span>
  </div>
  <c:if test="${liabilityJournal.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-journal.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityJournal.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-journal.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityJournal.treatyRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityJournal.treatyRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
