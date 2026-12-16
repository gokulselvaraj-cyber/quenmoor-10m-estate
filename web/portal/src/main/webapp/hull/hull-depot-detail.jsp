<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-depot-detail: hull depot for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Depot" />
</jsp:include>
<div class="qnm-page qnm-hull-depot">
  <h1>Hull Depot</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Depot no</th>
      <th>Hull ref</th>
      <th>Port of discharge</th>
      <th>Remarks</th>
      <th>Quantity</th>
      <th>Deductible amount</th>
      <th>Created ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullDepotList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.depotNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullDepot.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-depot.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(hullDepot.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${hullDepot.hullRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullDepot.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullDepot.remarks == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullDepot.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullDepot.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-depot.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${hullDepot.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-depot.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${hullDepot.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-depot.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${hullDepot.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-depot.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${hullDepot.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-depot.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${hullDepot.quantity gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-depot.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${hullDepot.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-depot.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(hullDepot.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${hullDepot.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-depot.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullDepot.approvedFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullDepot.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(hullDepot.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(hullDepot.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${hullDepot.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-depot.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(hullDepot.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${hullDepot.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-depot.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullDepot.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:if test="${hullDepot.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-depot.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(hullDepot.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${hullDepot.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-depot.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(hullDepot.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${hullDepot.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-depot.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(hullDepot.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullDepot.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(hullDepot.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${hullDepot.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-depot.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullDepot.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
