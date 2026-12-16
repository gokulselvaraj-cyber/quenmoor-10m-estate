<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-broker-recovery-list: emea broker recovery for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Broker Recovery" />
</jsp:include>
<div class="qnm-page qnm-emea-broker-recovery">
  <h1>Emea Broker Recovery</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Recovery no</th>
      <th>Broker ref</th>
      <th>Gross amount</th>
      <th>Cargo class</th>
      <th>Gross weight kg</th>
      <th>Voyage ref</th>
      <th>Remarks</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaBrokerRecoveryList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.recoveryNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(emeaBrokerRecovery.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaBrokerRecovery.remarks == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerRecovery.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(emeaBrokerRecovery.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaBrokerRecovery.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(emeaBrokerRecovery.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${emeaBrokerRecovery.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-recovery.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerRecovery.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-recovery.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(emeaBrokerRecovery.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaBrokerRecovery.grossAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerRecovery.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerRecovery.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-recovery.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaBrokerRecovery.cancelledFlag == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerRecovery.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerRecovery.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-recovery.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerRecovery.recoveryNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-recovery.recovery-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerRecovery.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-recovery.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaBrokerRecovery.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${emeaBrokerRecovery.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-recovery.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(emeaBrokerRecovery.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${emeaBrokerRecovery.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-recovery.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerRecovery.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-recovery.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaBrokerRecovery.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${emeaBrokerRecovery.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-recovery.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="recoveryNo">Recovery no</label>
    <input type="text" id="recoveryNo" name="recoveryNo" value="${fn:escapeXml(emeaBrokerRecovery.recoveryNo)}" />
    <span class="hint"><fmt:message key="hint.recovery-no" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaBrokerRecovery.remarks == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerRecovery.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaBrokerRecovery.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(emeaBrokerRecovery.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaBrokerRecovery.recoveryNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerRecovery.recoveryNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerRecovery.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-recovery.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerRecovery.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-recovery.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaBrokerRecovery.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaBrokerRecovery.cancelledFlag == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerRecovery.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(emeaBrokerRecovery.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaBrokerRecovery.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaBrokerRecovery.remarks == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerRecovery.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaBrokerRecovery.grossWeightKg == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerRecovery.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
