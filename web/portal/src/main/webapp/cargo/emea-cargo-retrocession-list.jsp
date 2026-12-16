<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-cargo-retrocession-list: emea cargo retrocession for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Cargo Retrocession" />
</jsp:include>
<div class="qnm-page qnm-emea-cargo-retrocession">
  <h1>Emea Cargo Retrocession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Retrocession no</th>
      <th>Cargo ref</th>
      <th>Quantity</th>
      <th>Gross amount</th>
      <th>Approved flag</th>
      <th>Cancelled flag</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaCargoRetrocessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.retrocessionNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(emeaCargoRetrocession.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaCargoRetrocession.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${emeaCargoRetrocession.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-retrocession.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoRetrocession.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-retrocession.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoRetrocession.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-retrocession.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoRetrocession.ratePct == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoRetrocession.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoRetrocession.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-retrocession.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoRetrocession.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-retrocession.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoRetrocession.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-retrocession.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoRetrocession.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-retrocession.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(emeaCargoRetrocession.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaCargoRetrocession.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${emeaCargoRetrocession.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-retrocession.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoRetrocession.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-retrocession.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoRetrocession.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-retrocession.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoRetrocession.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-retrocession.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoRetrocession.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-retrocession.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaCargoRetrocession.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaCargoRetrocession.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${emeaCargoRetrocession.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-retrocession.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoRetrocession.ratePct == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoRetrocession.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoRetrocession.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-retrocession.cancelled-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
