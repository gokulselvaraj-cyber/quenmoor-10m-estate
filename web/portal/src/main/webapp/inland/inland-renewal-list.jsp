<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-renewal-list: inland renewal for the nightly close --%>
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
  <c:if test="${inlandRenewal.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-renewal.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRenewal.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-renewal.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRenewal.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-renewal.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandRenewal.lienFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRenewal.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRenewal.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-renewal.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(inlandRenewal.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${inlandRenewal.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-renewal.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandRenewal.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRenewal.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(inlandRenewal.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandRenewal.sumInsured == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRenewal.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandRenewal.lienFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRenewal.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="renewalNo">Renewal no</label>
    <input type="text" id="renewalNo" name="renewalNo" value="${fn:escapeXml(inlandRenewal.renewalNo)}" />
    <span class="hint"><fmt:message key="hint.renewal-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="renewalNo">Renewal no</label>
    <input type="text" id="renewalNo" name="renewalNo" value="${fn:escapeXml(inlandRenewal.renewalNo)}" />
    <span class="hint"><fmt:message key="hint.renewal-no" /></span>
  </div>
  <c:if test="${inlandRenewal.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-renewal.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandRenewal.taxAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRenewal.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandRenewal.createdTs == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRenewal.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandRenewal.insuredName == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRenewal.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(inlandRenewal.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${inlandRenewal.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-renewal.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRenewal.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-renewal.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandRenewal.createdBy == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRenewal.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRenewal.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-renewal.lien-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
