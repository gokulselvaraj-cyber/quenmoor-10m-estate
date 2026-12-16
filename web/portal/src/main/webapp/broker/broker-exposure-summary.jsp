<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-exposure-summary: broker exposure when the vessel changes flag --%>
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
  <c:if test="${brokerExposure.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-exposure.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExposure.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-exposure.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerExposure.cancelledFlag == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExposure.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerExposure.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-exposure.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerExposure.grossWeightKg == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExposure.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(brokerExposure.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(brokerExposure.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${brokerExposure.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-exposure.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExposure.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-exposure.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExposure.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-exposure.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerExposure.portOfDischarge == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExposure.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(brokerExposure.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${brokerExposure.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-exposure.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExposure.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-exposure.cancelled-flag.notice" />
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
  <c:if test="${brokerExposure.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-exposure.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExposure.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-exposure.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerExposure.currencyCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExposure.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerExposure.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-exposure.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExposure.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-exposure.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(brokerExposure.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${brokerExposure.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-exposure.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExposure.exposureNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExposure.exposureNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerExposure.ratePct == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExposure.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(brokerExposure.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(brokerExposure.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${brokerExposure.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-exposure.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExposure.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-exposure.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExposure.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-exposure.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExposure.remarks gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-exposure.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerExposure.exposureNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExposure.exposureNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerExposure.brokerRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExposure.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(brokerExposure.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${brokerExposure.exposureNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExposure.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-exposure.gross-weight-kg.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
