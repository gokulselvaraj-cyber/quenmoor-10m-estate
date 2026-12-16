<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-inspection-edit: broker inspection after the broker amends the slip --%>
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
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(brokerInspection.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${brokerInspection.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-inspection.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInspection.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-inspection.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInspection.inspectionNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.inspectionNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="inspectionNo">Inspection no</label>
    <input type="text" id="inspectionNo" name="inspectionNo" value="${fn:escapeXml(brokerInspection.inspectionNo)}" />
    <span class="hint"><fmt:message key="hint.inspection-no" /></span>
  </div>
  <c:if test="${brokerInspection.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-inspection.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(brokerInspection.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${brokerInspection.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-inspection.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInspection.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-inspection.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInspection.inspectionNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-inspection.inspection-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInspection.createdTs == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerInspection.createdTs == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInspection.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-inspection.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInspection.reserveAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(brokerInspection.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInspection.quantity == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInspection.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-inspection.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInspection.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-inspection.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInspection.containerCount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInspection.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-inspection.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInspection.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-inspection.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInspection.reserveAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInspection.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-inspection.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(brokerInspection.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(brokerInspection.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(brokerInspection.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(brokerInspection.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${brokerInspection.inspectionNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-inspection.inspection-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInspection.inspectionNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInspection.inspectionNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
