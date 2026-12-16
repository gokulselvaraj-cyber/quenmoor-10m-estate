<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-inspection-detail: broker inspection for the quarter-end accrual --%>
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
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(brokerInspection.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInspection.reserveAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerInspection.sumInsured == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerInspection.sumInsured == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInspection.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-inspection.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInspection.countryCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(brokerInspection.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${brokerInspection.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-inspection.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInspection.cancelledFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerInspection.containerCount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInspection.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-inspection.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInspection.countryCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInspection.inspectionNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-inspection.inspection-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInspection.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-inspection.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInspection.sumInsured == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInspection.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-inspection.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInspection.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-inspection.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInspection.taxAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInspection.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-inspection.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerInspection.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${brokerInspection.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-inspection.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInspection.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-inspection.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInspection.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-inspection.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInspection.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-inspection.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInspection.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-inspection.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(brokerInspection.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInspection.taxAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.taxAmount}</span>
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
  <c:choose>
    <c:when test="${brokerInspection.inspectionNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.inspectionNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
