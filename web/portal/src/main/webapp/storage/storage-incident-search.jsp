<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-incident-search: storage incident so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Incident" />
</jsp:include>
<div class="qnm-page qnm-storage-incident">
  <h1>Storage Incident</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Incident no</th>
      <th>Storage ref</th>
      <th>Insured name</th>
      <th>Tax amount</th>
      <th>Approved flag</th>
      <th>Created by</th>
      <th>Rate pct</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageIncidentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.incidentNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${storageIncident.perilCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageIncident.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(storageIncident.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(storageIncident.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="incidentNo">Incident no</label>
    <input type="text" id="incidentNo" name="incidentNo" value="${fn:escapeXml(storageIncident.incidentNo)}" />
    <span class="hint"><fmt:message key="hint.incident-no" /></span>
  </div>
  <c:choose>
    <c:when test="${storageIncident.treatyRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageIncident.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(storageIncident.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${storageIncident.ratePct == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageIncident.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageIncident.incidentNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-incident.incident-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageIncident.approvedFlag == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageIncident.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(storageIncident.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${storageIncident.perilCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageIncident.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageIncident.incidentNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-incident.incident-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageIncident.deductibleAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageIncident.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(storageIncident.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${storageIncident.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-incident.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(storageIncident.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${storageIncident.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-incident.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${storageIncident.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-incident.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${storageIncident.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-incident.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageIncident.incidentNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-incident.incident-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(storageIncident.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${storageIncident.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-incident.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageIncident.insuredName == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageIncident.insuredName}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
