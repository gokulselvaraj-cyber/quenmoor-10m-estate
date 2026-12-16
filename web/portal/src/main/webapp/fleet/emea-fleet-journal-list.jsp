<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-fleet-journal-list: emea fleet journal ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Fleet Journal" />
</jsp:include>
<div class="qnm-page qnm-emea-fleet-journal">
  <h1>Emea Fleet Journal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Journal no</th>
      <th>Fleet ref</th>
      <th>Expiry date</th>
      <th>Status code</th>
      <th>Cargo class</th>
      <th>Sum insured</th>
      <th>Voyage ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaFleetJournalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.journalNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaFleetJournal.fleetRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-fleet-journal.fleet-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaFleetJournal.fleetRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetJournal.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaFleetJournal.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-journal.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaFleetJournal.voyageRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetJournal.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaFleetJournal.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-fleet-journal.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaFleetJournal.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetJournal.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaFleetJournal.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-journal.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetJournal.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-journal.country-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
