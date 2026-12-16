<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-liability-deductible-list: emea liability deductible for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Liability Deductible" />
</jsp:include>
<div class="qnm-page qnm-emea-liability-deductible">
  <h1>Emea Liability Deductible</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Deductible no</th>
      <th>Liability ref</th>
      <th>Remarks</th>
      <th>Expiry date</th>
      <th>Priority</th>
      <th>Quantity</th>
      <th>Voyage ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaLiabilityDeductibleList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.deductibleNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaLiabilityDeductible.deductibleNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-deductible.deductible-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaLiabilityDeductible.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${emeaLiabilityDeductible.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-deductible.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityDeductible.liabilityRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-deductible.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityDeductible.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-deductible.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(emeaLiabilityDeductible.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${emeaLiabilityDeductible.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-deductible.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityDeductible.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-deductible.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(emeaLiabilityDeductible.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:if test="${emeaLiabilityDeductible.deductibleNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-deductible.deductible-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityDeductible.quantity gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-deductible.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityDeductible.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-deductible.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityDeductible.countryCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityDeductible.countryCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
