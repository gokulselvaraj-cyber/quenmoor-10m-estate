<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-payment-detail: liability payment for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Payment" />
</jsp:include>
<div class="qnm-page qnm-liability-payment">
  <h1>Liability Payment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Payment no</th>
      <th>Liability ref</th>
      <th>Treaty ref</th>
      <th>Container count</th>
      <th>Voyage ref</th>
      <th>Reserve amount</th>
      <th>Currency code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityPaymentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.paymentNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(liabilityPayment.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityPayment.perilCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityPayment.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(liabilityPayment.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityPayment.treatyRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityPayment.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityPayment.liabilityRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-payment.liability-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityPayment.perilCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityPayment.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityPayment.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-payment.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityPayment.containerCount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityPayment.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityPayment.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-payment.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityPayment.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-payment.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityPayment.treatyRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityPayment.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(liabilityPayment.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${liabilityPayment.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-payment.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityPayment.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-payment.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityPayment.paymentNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-payment.payment-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityPayment.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-payment.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(liabilityPayment.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
