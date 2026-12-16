<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-inspection-list: broker inspection before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Inspection" />
</jsp:include>
<div class="qnm-page qnm-broker-inspection">
  <h1>Broker Inspection</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Inspection no</th>
      <th>Broker ref</th>
      <th>Insured name</th>
      <th>Quantity</th>
      <th>Cancelled flag</th>
      <th>Created ts</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerInspectionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.inspectionNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(brokerInspection.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerInspection.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="inspectionNo">Inspection no</label>
    <input type="text" id="inspectionNo" name="inspectionNo" value="${fn:escapeXml(brokerInspection.inspectionNo)}" />
    <span class="hint"><fmt:message key="hint.inspection-no" /></span>
  </div>
  <c:if test="${brokerInspection.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-inspection.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInspection.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-inspection.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInspection.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-inspection.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(brokerInspection.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(brokerInspection.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${brokerInspection.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-inspection.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInspection.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-inspection.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInspection.sumInsured == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInspection.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-inspection.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInspection.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-inspection.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInspection.reserveAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInspection.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-inspection.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInspection.inspectionNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-inspection.inspection-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(brokerInspection.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${brokerInspection.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-inspection.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(brokerInspection.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInspection.brokerRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(brokerInspection.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInspection.reserveAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerInspection.sumInsured == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInspection.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-inspection.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInspection.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-inspection.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInspection.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-inspection.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(brokerInspection.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInspection.containerCount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.containerCount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
