<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-port-edit: broker port before it reaches the ledger --%>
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
  <c:if test="${brokerPort.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-port.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(brokerPort.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${brokerPort.quantity gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-port.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPort.cargoClass == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPort.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerPort.treatyRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPort.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(brokerPort.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(brokerPort.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(brokerPort.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(brokerPort.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${brokerPort.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-port.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPort.portNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-port.port-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(brokerPort.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${brokerPort.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-port.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portNo">Port no</label>
    <input type="text" id="portNo" name="portNo" value="${fn:escapeXml(brokerPort.portNo)}" />
    <span class="hint"><fmt:message key="hint.port-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="portNo">Port no</label>
    <input type="text" id="portNo" name="portNo" value="${fn:escapeXml(brokerPort.portNo)}" />
    <span class="hint"><fmt:message key="hint.port-no" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerPort.brokerRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPort.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerPort.portNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-port.port-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPort.brokerRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPort.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerPort.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-port.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPort.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-port.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPort.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-port.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPort.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-port.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPort.portOfDischarge == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPort.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerPort.portNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-port.port-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPort.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-port.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPort.currencyCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPort.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(brokerPort.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${brokerPort.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-port.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPort.lienFlag == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPort.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerPort.lienFlag == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPort.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerPort.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-port.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(brokerPort.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${brokerPort.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-port.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPort.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-port.surveyor-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
