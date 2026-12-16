<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-carrier-detail: marine carrier for the monthly bordereau --%>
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
  <c:choose>
    <c:when test="${marineCarrier.updatedTs == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCarrier.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCarrier.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-carrier.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCarrier.lineCount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCarrier.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineCarrier.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${marineCarrier.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCarrier.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(marineCarrier.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(marineCarrier.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${marineCarrier.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-carrier.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineCarrier.priority gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-carrier.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="carrierNo">Carrier no</label>
    <input type="text" id="carrierNo" name="carrierNo" value="${fn:escapeXml(marineCarrier.carrierNo)}" />
    <span class="hint"><fmt:message key="hint.carrier-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(marineCarrier.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${marineCarrier.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-carrier.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(marineCarrier.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${marineCarrier.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-carrier.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineCarrier.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-carrier.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCarrier.countryCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCarrier.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="carrierNo">Carrier no</label>
    <input type="text" id="carrierNo" name="carrierNo" value="${fn:escapeXml(marineCarrier.carrierNo)}" />
    <span class="hint"><fmt:message key="hint.carrier-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(marineCarrier.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${marineCarrier.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-carrier.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${marineCarrier.priority gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-carrier.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(marineCarrier.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${marineCarrier.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-carrier.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(marineCarrier.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${marineCarrier.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-carrier.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${marineCarrier.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-carrier.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(marineCarrier.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(marineCarrier.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(marineCarrier.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(marineCarrier.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${marineCarrier.portOfLoading == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCarrier.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
