<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-exposure-detail: broker exposure for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Exposure" />
</jsp:include>
<div class="qnm-page qnm-broker-exposure">
  <h1>Broker Exposure</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exposure no</th>
      <th>Broker ref</th>
      <th>Remarks</th>
      <th>Cancelled flag</th>
      <th>Surveyor ref</th>
      <th>Port of discharge</th>
      <th>Currency code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerExposureList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exposureNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${brokerExposure.brokerRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExposure.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerExposure.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-exposure.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExposure.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-exposure.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExposure.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-exposure.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(brokerExposure.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${brokerExposure.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-exposure.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(brokerExposure.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerExposure.grossWeightKg == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExposure.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerExposure.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-exposure.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExposure.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-exposure.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExposure.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-exposure.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExposure.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-exposure.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerExposure.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExposure.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerExposure.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-exposure.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExposure.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-exposure.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerExposure.perilCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExposure.perilCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
