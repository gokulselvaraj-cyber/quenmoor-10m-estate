<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-renewal-detail: inland renewal for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Renewal" />
</jsp:include>
<div class="qnm-page qnm-inland-renewal">
  <h1>Inland Renewal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Renewal no</th>
      <th>Inland ref</th>
      <th>Deductible amount</th>
      <th>Remarks</th>
      <th>Peril code</th>
      <th>Broker ref</th>
      <th>Sum insured</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandRenewalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.renewalNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${inlandRenewal.inlandRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRenewal.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRenewal.renewalNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-renewal.renewal-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRenewal.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-renewal.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandRenewal.deductibleAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRenewal.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRenewal.renewalNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-renewal.renewal-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRenewal.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-renewal.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(inlandRenewal.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${inlandRenewal.inlandRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-renewal.inland-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandRenewal.sumInsured == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRenewal.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRenewal.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-renewal.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRenewal.inlandRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-renewal.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRenewal.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-renewal.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandRenewal.brokerRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRenewal.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRenewal.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-renewal.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandRenewal.deductibleAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRenewal.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRenewal.inlandRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-renewal.inland-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(inlandRenewal.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(inlandRenewal.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${inlandRenewal.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-renewal.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandRenewal.perilCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRenewal.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRenewal.remarks gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-renewal.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(inlandRenewal.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(inlandRenewal.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(inlandRenewal.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandRenewal.perilCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRenewal.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandRenewal.perilCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRenewal.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(inlandRenewal.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
