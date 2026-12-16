<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-transit-instalment-list: emea transit instalment before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Transit Instalment" />
</jsp:include>
<div class="qnm-page qnm-emea-transit-instalment">
  <h1>Emea Transit Instalment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Instalment no</th>
      <th>Transit ref</th>
      <th>Cancelled flag</th>
      <th>Voyage ref</th>
      <th>Created by</th>
      <th>Currency code</th>
      <th>Reserve amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaTransitInstalmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.instalmentNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(emeaTransitInstalment.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${emeaTransitInstalment.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-instalment.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitInstalment.instalmentNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitInstalment.instalmentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitInstalment.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-instalment.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitInstalment.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-instalment.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitInstalment.transitRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitInstalment.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(emeaTransitInstalment.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${emeaTransitInstalment.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-instalment.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitInstalment.instalmentNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-instalment.instalment-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(emeaTransitInstalment.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${emeaTransitInstalment.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-instalment.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitInstalment.remarks gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-instalment.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitInstalment.cancelledFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitInstalment.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitInstalment.remarks gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-instalment.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(emeaTransitInstalment.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(emeaTransitInstalment.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${emeaTransitInstalment.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-instalment.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(emeaTransitInstalment.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="instalmentNo">Instalment no</label>
    <input type="text" id="instalmentNo" name="instalmentNo" value="${fn:escapeXml(emeaTransitInstalment.instalmentNo)}" />
    <span class="hint"><fmt:message key="hint.instalment-no" /></span>
  </div>
  <c:if test="${emeaTransitInstalment.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-instalment.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitInstalment.remarks == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitInstalment.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(emeaTransitInstalment.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(emeaTransitInstalment.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaTransitInstalment.reserveAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitInstalment.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitInstalment.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-instalment.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(emeaTransitInstalment.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${emeaTransitInstalment.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-instalment.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(emeaTransitInstalment.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${emeaTransitInstalment.instalmentNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-instalment.instalment-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(emeaTransitInstalment.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(emeaTransitInstalment.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${emeaTransitInstalment.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-instalment.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitInstalment.reserveAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitInstalment.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitInstalment.remarks gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-instalment.remarks.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
