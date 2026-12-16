<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-commission-edit: inland commission before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Commission" />
</jsp:include>
<div class="qnm-page qnm-inland-commission">
  <h1>Inland Commission</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Commission no</th>
      <th>Inland ref</th>
      <th>Voyage ref</th>
      <th>Expiry date</th>
      <th>Remarks</th>
      <th>Lien flag</th>
      <th>Settlement date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandCommissionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.commissionNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandCommission.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-commission.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCommission.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-commission.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCommission.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-commission.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="commissionNo">Commission no</label>
    <input type="text" id="commissionNo" name="commissionNo" value="${fn:escapeXml(inlandCommission.commissionNo)}" />
    <span class="hint"><fmt:message key="hint.commission-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(inlandCommission.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandCommission.reserveAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCommission.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCommission.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-commission.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCommission.commissionNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-commission.commission-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(inlandCommission.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(inlandCommission.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${inlandCommission.remarks gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-commission.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCommission.settlementDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCommission.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCommission.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-commission.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(inlandCommission.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandCommission.taxAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCommission.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandCommission.taxAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCommission.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(inlandCommission.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(inlandCommission.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="commissionNo">Commission no</label>
    <input type="text" id="commissionNo" name="commissionNo" value="${fn:escapeXml(inlandCommission.commissionNo)}" />
    <span class="hint"><fmt:message key="hint.commission-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(inlandCommission.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(inlandCommission.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${inlandCommission.inlandRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-commission.inland-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(inlandCommission.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandCommission.priority == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCommission.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandCommission.voyageRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCommission.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandCommission.deductibleAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCommission.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(inlandCommission.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${inlandCommission.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-commission.deductible-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
