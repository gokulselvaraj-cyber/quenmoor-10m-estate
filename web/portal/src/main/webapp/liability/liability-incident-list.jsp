<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-incident-list: liability incident for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Incident" />
</jsp:include>
<div class="qnm-page qnm-liability-incident">
  <h1>Liability Incident</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Incident no</th>
      <th>Liability ref</th>
      <th>Broker ref</th>
      <th>Cargo class</th>
      <th>Treaty ref</th>
      <th>Settlement date</th>
      <th>Expiry date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityIncidentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.incidentNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${liabilityIncident.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-incident.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(liabilityIncident.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(liabilityIncident.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(liabilityIncident.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(liabilityIncident.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(liabilityIncident.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${liabilityIncident.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-incident.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(liabilityIncident.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(liabilityIncident.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${liabilityIncident.liabilityRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-incident.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityIncident.incidentNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-incident.incident-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(liabilityIncident.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${liabilityIncident.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-incident.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityIncident.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-incident.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityIncident.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-incident.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityIncident.brokerRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityIncident.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityIncident.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-incident.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityIncident.liabilityRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-incident.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityIncident.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-incident.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityIncident.netAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityIncident.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityIncident.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-incident.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityIncident.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-incident.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityIncident.settlementDate == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityIncident.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityIncident.liabilityRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-incident.liability-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityIncident.settlementDate == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityIncident.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(liabilityIncident.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityIncident.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:if test="${liabilityIncident.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-incident.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(liabilityIncident.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${liabilityIncident.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-incident.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityIncident.incidentNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-incident.incident-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(liabilityIncident.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(liabilityIncident.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(liabilityIncident.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(liabilityIncident.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(liabilityIncident.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(liabilityIncident.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(liabilityIncident.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="incidentNo">Incident no</label>
    <input type="text" id="incidentNo" name="incidentNo" value="${fn:escapeXml(liabilityIncident.incidentNo)}" />
    <span class="hint"><fmt:message key="hint.incident-no" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
