<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-port-summary: broker port so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Port" />
</jsp:include>
<div class="qnm-page qnm-broker-port">
  <h1>Broker Port</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Port no</th>
      <th>Broker ref</th>
      <th>Lien flag</th>
      <th>Cargo class</th>
      <th>Currency code</th>
      <th>Reserve amount</th>
      <th>Treaty ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerPortList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.portNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerPort.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-port.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPort.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-port.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(brokerPort.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(brokerPort.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerPort.treatyRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPort.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerPort.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-port.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPort.portNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPort.portNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(brokerPort.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${brokerPort.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-port.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPort.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-port.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(brokerPort.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(brokerPort.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
