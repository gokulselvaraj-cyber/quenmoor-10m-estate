<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-settlement-edit: broker settlement for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Settlement" />
</jsp:include>
<div class="qnm-page qnm-broker-settlement">
  <h1>Broker Settlement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Settlement no</th>
      <th>Broker ref</th>
      <th>Peril code</th>
      <th>Quantity</th>
      <th>Reserve amount</th>
      <th>Lien flag</th>
      <th>Remarks</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerSettlementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.settlementNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.remarks}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(brokerSettlement.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${brokerSettlement.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-settlement.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${brokerSettlement.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-settlement.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(brokerSettlement.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${brokerSettlement.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-settlement.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerSettlement.remarks == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerSettlement.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerSettlement.voyageRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerSettlement.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerSettlement.settlementNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-settlement.settlement-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(brokerSettlement.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(brokerSettlement.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerSettlement.settlementNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerSettlement.settlementNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(brokerSettlement.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${brokerSettlement.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-settlement.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerSettlement.brokerRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerSettlement.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerSettlement.effectiveDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerSettlement.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerSettlement.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-settlement.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerSettlement.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-settlement.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementNo">Settlement no</label>
    <input type="text" id="settlementNo" name="settlementNo" value="${fn:escapeXml(brokerSettlement.settlementNo)}" />
    <span class="hint"><fmt:message key="hint.settlement-no" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
