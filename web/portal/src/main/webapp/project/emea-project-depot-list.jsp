<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-project-depot-list: emea project depot when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Project Depot" />
</jsp:include>
<div class="qnm-page qnm-emea-project-depot">
  <h1>Emea Project Depot</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Depot no</th>
      <th>Project ref</th>
      <th>Settlement date</th>
      <th>Status code</th>
      <th>Tax amount</th>
      <th>Created ts</th>
      <th>Remarks</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaProjectDepotList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.depotNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.remarks}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(emeaProjectDepot.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${emeaProjectDepot.depotNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-depot.depot-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectDepot.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-depot.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectDepot.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-depot.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectDepot.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-depot.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectDepot.cancelledFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectDepot.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectDepot.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-depot.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(emeaProjectDepot.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(emeaProjectDepot.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${emeaProjectDepot.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-depot.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(emeaProjectDepot.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectDepot.grossWeightKg == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectDepot.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectDepot.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-depot.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectDepot.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-depot.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectDepot.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-depot.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectDepot.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-depot.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaProjectDepot.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectDepot.portOfDischarge == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectDepot.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
