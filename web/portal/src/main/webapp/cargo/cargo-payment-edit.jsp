<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-payment-edit: cargo payment once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Payment" />
</jsp:include>
<div class="qnm-page qnm-cargo-payment">
  <h1>Cargo Payment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Payment no</th>
      <th>Cargo ref</th>
      <th>Port of loading</th>
      <th>Created ts</th>
      <th>Rate pct</th>
      <th>Quantity</th>
      <th>Cancelled flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoPaymentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.paymentNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${cargoPayment.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-payment.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoPayment.remarks gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-payment.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(cargoPayment.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoPayment.portOfLoading == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoPayment.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(cargoPayment.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${cargoPayment.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-payment.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(cargoPayment.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${cargoPayment.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-payment.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(cargoPayment.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoPayment.currencyCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoPayment.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoPayment.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-payment.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoPayment.currencyCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoPayment.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoPayment.currencyCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoPayment.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoPayment.cargoRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-payment.cargo-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoPayment.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoPayment.cancelledFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoPayment.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(cargoPayment.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(cargoPayment.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${cargoPayment.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-payment.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoPayment.remarks == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoPayment.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoPayment.paymentNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-payment.payment-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoPayment.priority gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-payment.priority.notice" />
    </div>
  </c:if>
  <c:if test="${cargoPayment.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-payment.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoPayment.approvedFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoPayment.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(cargoPayment.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoPayment.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:if test="${cargoPayment.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-payment.remarks.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
