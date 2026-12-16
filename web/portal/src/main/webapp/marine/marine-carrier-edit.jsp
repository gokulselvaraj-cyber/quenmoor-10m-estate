<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-carrier-edit: marine carrier for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Carrier" />
</jsp:include>
<div class="qnm-page qnm-marine-carrier">
  <h1>Marine Carrier</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Carrier no</th>
      <th>Marine ref</th>
      <th>Currency code</th>
      <th>Priority</th>
      <th>Line count</th>
      <th>Port of discharge</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineCarrierList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.carrierNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineCarrier.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-carrier.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCarrier.grossWeightKg == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCarrier.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(marineCarrier.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${marineCarrier.countryCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCarrier.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCarrier.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-carrier.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(marineCarrier.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${marineCarrier.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-carrier.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineCarrier.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-carrier.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${marineCarrier.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-carrier.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineCarrier.priority gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-carrier.priority.notice" />
    </div>
  </c:if>
  <c:if test="${marineCarrier.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-carrier.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCarrier.currencyCode == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCarrier.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCarrier.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-carrier.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${marineCarrier.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-carrier.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(marineCarrier.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(marineCarrier.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${marineCarrier.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-carrier.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(marineCarrier.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(marineCarrier.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
